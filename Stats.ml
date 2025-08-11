(* mean: compute average as float using map and fold *)
let mean (lst : int list) =
  (* Convert ints to floats *)
  let floats = List.map float_of_int lst in
  (* Sum using fold over floats starting at 0.0 *)
  let total = List.fold_left ( +. ) 0.0 floats in
  (* Divide by length converted to float *)
  total /. float_of_int (List.length lst)

(* median: compute median after sorting ascending *)
let median (lst : int list) =
  (* Sort the list using default integer compare *)
  let sorted = List.sort compare lst in
  (* Compute length once *)
  let n = List.length sorted in
  (* For even length, average middle two; for odd, take middle *)
  if n mod 2 = 0 then
    let a = List.nth sorted (n / 2 - 1) in          (* Left middle element *)
    let b = List.nth sorted (n / 2) in              (* Right middle element *)
    (float_of_int (a + b)) /. 2.0                   (* Average as float *)
  else
    float_of_int (List.nth sorted (n / 2))          (* Exact middle for odd length *)

(* runs: compress sorted list into (value, count) pairs *)
let runs (sorted : int list) =
  (* Tail-recursive helper that walks the list building (value,count) *)
  let rec aux acc current count = function
    | [] -> List.rev ((current, count) :: acc)      (* End: push last run and reverse acc *)
    | x :: xs when x = current -> aux acc current (count + 1) xs  (* Extend same run *)
    | x :: xs -> aux ((current, count) :: acc) x 1 xs             (* Start new run *)
  in
  match sorted with
  | [] -> []                                        (* Empty list yields no runs *)
  | x :: xs -> aux [] x 1 xs                        (* Initialize with first element *)

(* mode_list: return all modes as a list (supports multimodal) *)
let mode_list (lst : int list) =
  (* Sort input to group equal values *)
  let sorted = List.sort compare lst in
  (* Build (value,count) pairs *)
  let pairs = runs sorted in
  (* Find maximum count across pairs *)
  let max_count =
    List.fold_left (fun m (_, c) -> if c > m then c else m) 0 pairs
  in
  (* Filter pairs with count = max_count and extract values *)
  pairs
  |> List.filter (fun (_, c) -> c = max_count)
  |> List.map fst

(* pretty_print_int_list: helper to print list of ints like [a, b, c] *)
let pretty_print_int_list (xs : int list) =
  print_string "[";
  let rec loop = function
    | [] -> ()
    | [x] -> print_int x
    | x :: tl -> print_int x; print_string ", "; loop tl
  in
  loop xs;
  print_endline "]"

(* Demo / test *)
let () =
  let numbers = [4; 2; 5; 2; 3; 2; 8; 5; 5] in            (* Sample data *)
  Printf.printf "Mean: %.2f\n" (mean numbers);            (* Print mean *)
  Printf.printf "Median: %.2f\n" (median numbers);        (* Print median *)
  print_string "Mode(s): ";                               (* Label for modes *)
  pretty_print_int_list (mode_list numbers)               (* Print all modes *)
